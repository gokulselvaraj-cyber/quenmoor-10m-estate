# Baltic1Project Adjuster

Underwriting authority limits apply to the baltic1project adjuster; amounts above the limit go to a referral queue.
Every change to a baltic1project adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| contact email | str | 80 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |

Owner: Finance team.
