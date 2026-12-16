# Emea2Fleet Tariff

The nightly batch picks up open emea2fleet tariff records and carries them into the bordereau extract.
The nightly batch picks up open emea2fleet tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 16 |
| currency code | code | 3 |
| insured name | str | 60 |
| peril code | code | 4 |
| expiry date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Operations team.
