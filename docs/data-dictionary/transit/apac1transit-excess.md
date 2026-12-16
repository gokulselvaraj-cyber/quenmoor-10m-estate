# Apac1Transit Excess

Underwriting authority limits apply to the apac1transit excess; amounts above the limit go to a referral queue.
Every change to a apac1transit excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 10 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |

Owner: Operations team.
