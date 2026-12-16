# Amer1Offshore Voyage

The nightly batch picks up open amer1offshore voyage records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1offshore voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| container count | int | 5 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| peril code | code | 4 |

Owner: Underwriting team.
