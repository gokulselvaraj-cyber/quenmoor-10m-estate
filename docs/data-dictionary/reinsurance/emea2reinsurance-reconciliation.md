# Emea2Reinsurance Reconciliation

The nightly batch picks up open emea2reinsurance reconciliation records and carries them into the bordereau extract.
The nightly batch picks up open emea2reinsurance reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 16 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| peril code | code | 4 |
| effective date | date | 8 |

Owner: Reinsurance team.
