# Levant2Marine Ledger

Every change to a levant2marine ledger is written to the audit table with the user id and a timestamp.
The levant2marine ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| status code | code | 3 |
| contact email | str | 80 |

Owner: Operations team.
