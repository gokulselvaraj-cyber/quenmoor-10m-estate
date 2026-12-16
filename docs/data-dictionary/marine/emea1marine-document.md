# Emea1Marine Document

The nightly batch picks up open emea1marine document records and carries them into the bordereau extract.
Every change to a emea1marine document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 12 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| line count | int | 5 |
| sum insured | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
