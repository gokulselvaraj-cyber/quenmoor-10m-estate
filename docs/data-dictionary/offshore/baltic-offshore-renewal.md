# Baltic Offshore Renewal

Every change to a baltic offshore renewal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic offshore renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| offshore ref | str | 16 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Reinsurance team.
