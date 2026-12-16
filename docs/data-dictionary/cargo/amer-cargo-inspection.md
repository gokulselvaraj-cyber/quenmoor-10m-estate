# Amer Cargo Inspection

The nightly batch picks up open amer cargo inspection records and carries them into the bordereau extract.
The nightly batch picks up open amer cargo inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 10 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
