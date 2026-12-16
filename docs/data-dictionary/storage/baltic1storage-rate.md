# Baltic1Storage Rate

Every change to a baltic1storage rate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1storage rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
