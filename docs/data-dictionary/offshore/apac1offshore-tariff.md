# Apac1Offshore Tariff

Every change to a apac1offshore tariff is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1offshore tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 10 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| container count | int | 5 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| country code | code | 2 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| status code | code | 3 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
