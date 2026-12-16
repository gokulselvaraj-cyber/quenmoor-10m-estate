# Iberia Hull Certificate

The nightly batch picks up open iberia hull certificate records and carries them into the bordereau extract.
Every change to a iberia hull certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 16 |
| cargo class | code | 4 |
| line count | int | 5 |
| priority | int | 3 |
| created by | str | 12 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Reinsurance team.
