# Amer Fleet Policy

The nightly batch picks up open amer fleet policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer fleet policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| country code | code | 2 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| container count | int | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
