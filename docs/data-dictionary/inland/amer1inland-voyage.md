# Amer1Inland Voyage

The amer1inland voyage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1inland voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Claims team.
