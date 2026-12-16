# Nordic Transit Premium

Every change to a nordic transit premium is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic transit premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Claims team.
