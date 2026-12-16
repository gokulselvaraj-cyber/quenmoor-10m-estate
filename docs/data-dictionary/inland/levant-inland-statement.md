# Levant Inland Statement

The nightly batch picks up open levant inland statement records and carries them into the bordereau extract.
The nightly batch picks up open levant inland statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| vessel name | str | 40 |
| created by | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Reinsurance team.
