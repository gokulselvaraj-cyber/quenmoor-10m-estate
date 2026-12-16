# Emea2Cargo Tariff

The nightly batch picks up open emea2cargo tariff records and carries them into the bordereau extract.
Every change to a emea2cargo tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 12 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| country code | code | 2 |
| updated ts | ts | 26 |
| container count | int | 5 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Claims team.
