# Apac Reinsurance Rate

The nightly batch picks up open apac reinsurance rate records and carries them into the bordereau extract.
The nightly batch picks up open apac reinsurance rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 12 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| line count | int | 5 |
| container count | int | 5 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| peril code | code | 4 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Underwriting team.
