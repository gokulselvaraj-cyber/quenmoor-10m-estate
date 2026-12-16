# Gulf1Transit Surveyor

Every change to a gulf1transit surveyor is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1transit surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| remarks | str | 120 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| priority | int | 3 |

Owner: Claims team.
