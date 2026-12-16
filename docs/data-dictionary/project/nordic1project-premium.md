# Nordic1Project Premium

Underwriting authority limits apply to the nordic1project premium; amounts above the limit go to a referral queue.
Every change to a nordic1project premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| created by | str | 12 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
