# Nordic Reinsurance Invoice

Every change to a nordic reinsurance invoice is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic reinsurance invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 10 |
| created by | str | 12 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| settlement date | date | 8 |
| line count | int | 5 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Finance team.
