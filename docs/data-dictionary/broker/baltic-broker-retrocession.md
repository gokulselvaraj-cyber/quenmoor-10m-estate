# Baltic Broker Retrocession

The nightly batch picks up open baltic broker retrocession records and carries them into the bordereau extract.
The nightly batch picks up open baltic broker retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 10 |
| effective date | date | 8 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |

Owner: Claims team.
