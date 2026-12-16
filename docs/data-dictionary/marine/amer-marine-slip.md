# Amer Marine Slip

Underwriting authority limits apply to the amer marine slip; amounts above the limit go to a referral queue.
The amer marine slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 12 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |

Owner: Underwriting team.
