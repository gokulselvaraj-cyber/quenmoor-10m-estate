# Gulf1Offshore Warranty

Every change to a gulf1offshore warranty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1offshore warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 16 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
