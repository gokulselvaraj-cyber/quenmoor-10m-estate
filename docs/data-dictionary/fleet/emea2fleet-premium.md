# Emea2Fleet Premium

Underwriting authority limits apply to the emea2fleet premium; amounts above the limit go to a referral queue.
Every change to a emea2fleet premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 10 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| remarks | str | 120 |
| created by | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| effective date | date | 8 |
| contact email | str | 80 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
