# Baltic Project Treaty

The nightly batch picks up open baltic project treaty records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic project treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 16 |
| port of loading | str | 5 |
| priority | int | 3 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Claims team.
