# Baltic1Cargo Policy

Every change to a baltic1cargo policy is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1cargo policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| peril code | code | 4 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| country code | code | 2 |
| effective date | date | 8 |

Owner: Operations team.
