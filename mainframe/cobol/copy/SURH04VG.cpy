      * ==================================================================
      * COPYBOOK : SURH04VG - LEVANT HULL SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURH04VG.
           05  SURH-REC-TYPE        PIC X(2).
           05  SURH-SURVEYOR-NO           PIC X(12).
           05  SURH-HULL-REF              PIC X(16).
           05  SURH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURH-EFFECTIVE-DATE        PIC 9(8).
           05  SURH-EFFECTIVE-DATE-R REDEFINES SURH-EFFECTIVE-DATE.
               10  SURH-YYYY  PIC 9(4).
               10  SURH-MM    PIC 99.
               10  SURH-DD    PIC 99.
           05  SURH-EXPIRY-DATE           PIC 9(8).
           05  SURH-EXPIRY-DATE-R REDEFINES SURH-EXPIRY-DATE.
               10  SURH-YYYY  PIC 9(4).
               10  SURH-MM    PIC 99.
               10  SURH-DD    PIC 99.
           05  SURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURH-APPROVED-FLAG         PIC X.
           05  SURH-LINE-COUNT            PIC S9(9) COMP.
           05  SURH-VESSEL-NAME           PIC X(40).
           05  SURH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURH-PERIL-CODE            PIC X(4).
           05  SURH-LIEN-FLAG             PIC X.
           05  SURH-FILLER          PIC X(20).
