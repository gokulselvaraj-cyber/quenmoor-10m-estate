# Emea2Storage Recovery

The nightly batch picks up open emea2storage recovery records and carries them into the bordereau extract.
The nightly batch picks up open emea2storage recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 10 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Underwriting team.
