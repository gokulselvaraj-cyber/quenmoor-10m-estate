# Nordic1Storage Vessel

Every change to a nordic1storage vessel is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1storage vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 10 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| created by | str | 12 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
