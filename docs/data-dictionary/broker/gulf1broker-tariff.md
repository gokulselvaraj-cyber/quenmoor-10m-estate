# Gulf1Broker Tariff

Every change to a gulf1broker tariff is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1broker tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| created by | str | 12 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Operations team.
