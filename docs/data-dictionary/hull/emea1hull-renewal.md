# Emea1Hull Renewal

The nightly batch picks up open emea1hull renewal records and carries them into the bordereau extract.
The emea1hull renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 10 |
| expiry date | date | 8 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| net amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |

Owner: Underwriting team.
