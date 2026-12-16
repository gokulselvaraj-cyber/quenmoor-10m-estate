# Emea Broker Exposure

The nightly batch picks up open emea broker exposure records and carries them into the bordereau extract.
The nightly batch picks up open emea broker exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| container count | int | 5 |
| created by | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Claims team.
