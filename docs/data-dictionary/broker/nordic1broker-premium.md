# Nordic1Broker Premium

Every change to a nordic1broker premium is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1broker premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| line count | int | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Operations team.
