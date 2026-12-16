# Emea2Marine Reconciliation

The nightly batch picks up open emea2marine reconciliation records and carries them into the bordereau extract.
Every change to a emea2marine reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 10 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| contact email | str | 80 |
| created by | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Reinsurance team.
