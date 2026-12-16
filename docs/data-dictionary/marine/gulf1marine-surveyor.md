# Gulf1Marine Surveyor

Underwriting authority limits apply to the gulf1marine surveyor; amounts above the limit go to a referral queue.
Every change to a gulf1marine surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 12 |
| country code | code | 2 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| remarks | str | 120 |

Owner: Finance team.
