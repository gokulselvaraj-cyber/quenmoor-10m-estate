# Baltic Reinsurance Recovery

The baltic reinsurance recovery is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic reinsurance recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 12 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
