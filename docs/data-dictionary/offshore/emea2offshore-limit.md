# Emea2Offshore Limit

Every change to a emea2offshore limit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2offshore limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 16 |
| port of discharge | str | 5 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| container count | int | 5 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
