# Emea Inland Peril

The emea inland peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea inland peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| expiry date | date | 8 |

Owner: Claims team.
