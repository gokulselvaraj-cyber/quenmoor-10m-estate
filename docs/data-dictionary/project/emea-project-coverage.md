# Emea Project Coverage

Every change to a emea project coverage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea project coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| effective date | date | 8 |

Owner: Reinsurance team.
