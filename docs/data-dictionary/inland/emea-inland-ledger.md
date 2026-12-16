# Emea Inland Ledger

The nightly batch picks up open emea inland ledger records and carries them into the bordereau extract.
Every change to a emea inland ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 10 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| expiry date | date | 8 |

Owner: Claims team.
