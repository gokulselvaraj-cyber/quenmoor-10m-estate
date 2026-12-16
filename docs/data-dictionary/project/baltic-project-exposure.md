# Baltic Project Exposure

Underwriting authority limits apply to the baltic project exposure; amounts above the limit go to a referral queue.
Every change to a baltic project exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |
| effective date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| quantity | int | 9 |

Owner: Operations team.
