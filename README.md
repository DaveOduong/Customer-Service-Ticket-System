# Customer Service Ticket System (CSTS)
<img width="440" height="288" alt="image" src="https://github.com/user-attachments/assets/e3da3736-df21-4dd6-babd-6ddd8fcc8f6c" />
<img width="440" height="288" alt="image" src="https://github.com/user-attachments/assets/5cce05f6-0262-4f5e-97d5-16ede5149154" />




## 1. System Overview
The Customer Service Ticket System (CSTS) is a bilingual customer support application designed to record, manage, and track customer issues. It supports English and Swahili, file-based data storage, customer feedback, and restricted administrator access.

## 2. System Initialization
The application begins with a language selection prompt:
- `1` – Swahili
- `2` – English

The selected language applies to all menus, instructions, and system messages. Users can change languages during a session.

## 3. Main Menu

| Option | Function |
|---|---|
| 1 | Create Support Ticket |
| 2 | Rate Our Service |
| 3 | Language Settings |
| 4 | FAQs |
| 5 | Administrator Access |
| 9 | Exit System |

## 4. Core Functionalities

**4.1 Ticket Generation**
- Users select an issue category (A–G).
- Enter a description of the problem.
- The system generates a unique ticket ID.
- Tickets are saved in `tickets.txt` using append mode (`"a"`).

Example ID: `A-0001-03/05/26`

**4.2 Customer Feedback**

Users rate the service from 1 (Very Poor) to 5 (Excellent). A confirmation message is displayed after submission.

**4.3 FAQs and Language Settings**

Provides answers to common questions and allows users to switch between English and Swahili.

**4.4 Administrator Access**

Access to ticket records requires authentication.

- Username: `admin`
- Password: `1234`

Successful login allows administrators to view stored tickets.

## 5. Technical Architecture

| Component | Implementation |
|---|---|
| Data Storage | `tickets.txt` |
| File Writing | `fprintf()` |
| File Mode | Append (`"a"`) |
| Input Validation | Input checking and buffer clearing |
| Authentication | Credential validation |
| Program Control | `while(1)` and `break` |
| Ticket Tracking | Sequential IDs and date formatting |

## 6. Future Enhancements
- Database integration (MySQL).
- Improved administrator authentication.
- Ticket status tracking.
- Automated audit logging.
- Customer feedback reports.

## 7. Conclusion
CSTS provides a simple, bilingual approach to customer support through ticket generation, persistent file storage, customer feedback, and administrator access. It demonstrates practical applications of file handling, input validation, authentication, and program control in C programming.
