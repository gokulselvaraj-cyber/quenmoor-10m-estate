# Marine Condition

The nightly batch picks up open marine condition records and carries them into the bordereau extract.
Underwriting authority limits apply to the marine condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 16 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| country code | code | 2 |

Owner: Finance team.
