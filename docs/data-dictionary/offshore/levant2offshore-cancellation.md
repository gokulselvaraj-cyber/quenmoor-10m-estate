# Levant2Offshore Cancellation

Every change to a levant2offshore cancellation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2offshore cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 12 |
| created by | str | 12 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| country code | code | 2 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Reinsurance team.
