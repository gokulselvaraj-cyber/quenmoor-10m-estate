# Emea1Liability Tariff

The nightly batch picks up open emea1liability tariff records and carries them into the bordereau extract.
Every change to a emea1liability tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 10 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| sum insured | dec | 15 |

Owner: Claims team.
