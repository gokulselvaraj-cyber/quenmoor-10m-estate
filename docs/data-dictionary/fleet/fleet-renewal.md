# Fleet Renewal

The nightly batch picks up open fleet renewal records and carries them into the bordereau extract.
The nightly batch picks up open fleet renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 16 |
| currency code | code | 3 |
| container count | int | 5 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| settlement date | date | 8 |

Owner: Operations team.
