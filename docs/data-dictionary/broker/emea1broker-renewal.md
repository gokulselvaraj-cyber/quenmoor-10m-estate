# Emea1Broker Renewal

The nightly batch picks up open emea1broker renewal records and carries them into the bordereau extract.
The nightly batch picks up open emea1broker renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 16 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Finance team.
