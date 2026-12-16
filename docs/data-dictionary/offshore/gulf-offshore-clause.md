# Gulf Offshore Clause

Underwriting authority limits apply to the gulf offshore clause; amounts above the limit go to a referral queue.
Every change to a gulf offshore clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 10 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| container count | int | 5 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
