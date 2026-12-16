# Emea Broker Journal

The nightly batch picks up open emea broker journal records and carries them into the bordereau extract.
The nightly batch picks up open emea broker journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| gross amount | dec | 15 |

Owner: Finance team.
