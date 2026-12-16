# Amer Broker Retrocession

The nightly batch picks up open amer broker retrocession records and carries them into the bordereau extract.
Every change to a amer broker retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |
| created ts | ts | 26 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Underwriting team.
