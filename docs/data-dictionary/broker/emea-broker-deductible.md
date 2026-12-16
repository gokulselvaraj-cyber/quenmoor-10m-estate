# Emea Broker Deductible

Every change to a emea broker deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea broker deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 10 |
| quantity | int | 9 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Underwriting team.
