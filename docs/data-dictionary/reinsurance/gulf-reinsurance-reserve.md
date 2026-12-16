# Gulf Reinsurance Reserve

Every change to a gulf reinsurance reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf reinsurance reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
