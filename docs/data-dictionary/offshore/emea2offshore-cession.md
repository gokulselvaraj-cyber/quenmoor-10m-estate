# Emea2Offshore Cession

Every change to a emea2offshore cession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2offshore cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 16 |
| settlement date | date | 8 |
| created by | str | 12 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Underwriting team.
