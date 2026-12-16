# Hull Treaty

The nightly batch picks up open hull treaty records and carries them into the bordereau extract.
The nightly batch picks up open hull treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| peril code | code | 4 |
| port of loading | str | 5 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Underwriting team.
