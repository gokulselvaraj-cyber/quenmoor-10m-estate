# Levant2Cargo Salvage

The nightly batch picks up open levant2cargo salvage records and carries them into the bordereau extract.
Every change to a levant2cargo salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| cargo class | code | 4 |

Owner: Reinsurance team.
