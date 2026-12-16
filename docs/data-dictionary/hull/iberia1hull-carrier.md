# Iberia1Hull Carrier

The iberia1hull carrier is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1hull carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| effective date | date | 8 |
| created ts | ts | 26 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |

Owner: Claims team.
