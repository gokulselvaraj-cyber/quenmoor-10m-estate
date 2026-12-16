# Apac1Broker Ledger

The apac1broker ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1broker ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 16 |
| created by | str | 12 |
| contact email | str | 80 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |

Owner: Underwriting team.
