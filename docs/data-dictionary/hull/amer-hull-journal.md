# Amer Hull Journal

The nightly batch picks up open amer hull journal records and carries them into the bordereau extract.
Every change to a amer hull journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 12 |
| peril code | code | 4 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| insured name | str | 60 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
