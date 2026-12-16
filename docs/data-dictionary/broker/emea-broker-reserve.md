# Emea Broker Reserve

The nightly batch picks up open emea broker reserve records and carries them into the bordereau extract.
The nightly batch picks up open emea broker reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| priority | int | 3 |
| updated ts | ts | 26 |
| status code | code | 3 |
| peril code | code | 4 |
| tax amount | dec | 13 |

Owner: Underwriting team.
