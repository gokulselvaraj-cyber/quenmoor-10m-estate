# Baltic Offshore Instalment

The nightly batch picks up open baltic offshore instalment records and carries them into the bordereau extract.
Every change to a baltic offshore instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| offshore ref | str | 16 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| status code | code | 3 |
| cargo class | code | 4 |

Owner: Claims team.
