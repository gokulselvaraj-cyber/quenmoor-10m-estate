# Baltic1Marine Rate

Every change to a baltic1marine rate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1marine rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 16 |
| settlement date | date | 8 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |
| line count | int | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Claims team.
