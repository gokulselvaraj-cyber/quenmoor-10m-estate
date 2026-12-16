# Iberia1Hull Certificate

The nightly batch picks up open iberia1hull certificate records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1hull certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 16 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| line count | int | 5 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| status code | code | 3 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| currency code | code | 3 |

Owner: Underwriting team.
