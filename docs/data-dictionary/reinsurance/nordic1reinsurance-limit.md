# Nordic1Reinsurance Limit

Underwriting authority limits apply to the nordic1reinsurance limit; amounts above the limit go to a referral queue.
Every change to a nordic1reinsurance limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| line count | int | 5 |
| effective date | date | 8 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| expiry date | date | 8 |

Owner: Reinsurance team.
