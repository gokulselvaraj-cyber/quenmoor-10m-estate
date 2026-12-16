# Emea2Reinsurance Depot

The nightly batch picks up open emea2reinsurance depot records and carries them into the bordereau extract.
The emea2reinsurance depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 16 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| tax amount | dec | 13 |
| country code | code | 2 |

Owner: Underwriting team.
