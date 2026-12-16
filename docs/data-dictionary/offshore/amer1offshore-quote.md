# Amer1Offshore Quote

Every change to a amer1offshore quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1offshore quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 10 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Claims team.
