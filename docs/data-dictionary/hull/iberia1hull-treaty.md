# Iberia1Hull Treaty

The nightly batch picks up open iberia1hull treaty records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1hull treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 12 |
| updated ts | ts | 26 |
| status code | code | 3 |
| container count | int | 5 |
| line count | int | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |
| rate pct | dec | 7 |

Owner: Underwriting team.
