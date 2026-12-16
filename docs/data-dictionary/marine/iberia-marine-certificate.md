# Iberia Marine Certificate

Every change to a iberia marine certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia marine certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 16 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| broker ref | str | 14 |
| effective date | date | 8 |
| contact email | str | 80 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Claims team.
