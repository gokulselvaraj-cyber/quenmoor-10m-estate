# Emea2Reinsurance Incident

The nightly batch picks up open emea2reinsurance incident records and carries them into the bordereau extract.
The emea2reinsurance incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 16 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
