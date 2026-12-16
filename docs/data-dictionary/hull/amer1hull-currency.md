# Amer1Hull Currency

The nightly batch picks up open amer1hull currency records and carries them into the bordereau extract.
The amer1hull currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 16 |
| expiry date | date | 8 |
| currency code | code | 3 |
| line count | int | 5 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |

Owner: Underwriting team.
