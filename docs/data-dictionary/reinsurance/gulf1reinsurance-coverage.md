# Gulf1Reinsurance Coverage

The nightly batch picks up open gulf1reinsurance coverage records and carries them into the bordereau extract.
The nightly batch picks up open gulf1reinsurance coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| effective date | date | 8 |
| container count | int | 5 |
| port of discharge | str | 5 |
| country code | code | 2 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
