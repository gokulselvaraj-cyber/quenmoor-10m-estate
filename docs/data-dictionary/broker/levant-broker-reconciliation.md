# Levant Broker Reconciliation

Every change to a levant broker reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant broker reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| remarks | str | 120 |
| peril code | code | 4 |
| contact email | str | 80 |
| country code | code | 2 |
| cargo class | code | 4 |
| container count | int | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Finance team.
