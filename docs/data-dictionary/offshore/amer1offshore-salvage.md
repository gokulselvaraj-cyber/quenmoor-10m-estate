# Amer1Offshore Salvage

The nightly batch picks up open amer1offshore salvage records and carries them into the bordereau extract.
Every change to a amer1offshore salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |

Owner: Reinsurance team.
