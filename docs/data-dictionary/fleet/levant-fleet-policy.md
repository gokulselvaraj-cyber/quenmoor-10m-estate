# Levant Fleet Policy

The nightly batch picks up open levant fleet policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant fleet policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 10 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |

Owner: Reinsurance team.
