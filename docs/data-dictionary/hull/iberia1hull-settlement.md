# Iberia1Hull Settlement

The nightly batch picks up open iberia1hull settlement records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1hull settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| container count | int | 5 |

Owner: Claims team.
