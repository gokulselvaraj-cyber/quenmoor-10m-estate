# Levant Transit Adjuster

The nightly batch picks up open levant transit adjuster records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant transit adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| remarks | str | 120 |
| container count | int | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
