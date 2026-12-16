# Amer1Hull Route

The nightly batch picks up open amer1hull route records and carries them into the bordereau extract.
Every change to a amer1hull route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| line count | int | 5 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| peril code | code | 4 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
