# Baltic Marine Treaty

Every change to a baltic marine treaty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic marine treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 10 |
| insured name | str | 60 |
| cargo class | code | 4 |
| contact email | str | 80 |
| country code | code | 2 |
| net amount | dec | 15 |
| status code | code | 3 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Claims team.
