# Baltic Project Insured

Every change to a baltic project insured is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic project insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 16 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
