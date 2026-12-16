# Offshore Peril

The nightly batch picks up open offshore peril records and carries them into the bordereau extract.
Every change to a offshore peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 12 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| settlement date | date | 8 |

Owner: Reinsurance team.
