# Emea2Broker Allocation

The nightly batch picks up open emea2broker allocation records and carries them into the bordereau extract.
The emea2broker allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 12 |
| country code | code | 2 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| created by | str | 12 |
| effective date | date | 8 |
| remarks | str | 120 |

Owner: Underwriting team.
