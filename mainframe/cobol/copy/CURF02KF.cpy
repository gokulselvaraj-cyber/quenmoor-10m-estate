      * ==================================================================
      * COPYBOOK : CURF02KF - NORDIC FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF02KF.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(16).
           05  CURF-TREATY-REF            PIC X(12).
           05  CURF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURF-QUANTITY              PIC S9(9) COMP.
           05  CURF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURF-INSURED-NAME          PIC X(60).
           05  CURF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURF-VOYAGE-REF            PIC X(16).
           05  CURF-EFFECTIVE-DATE        PIC 9(8).
           05  CURF-EFFECTIVE-DATE-R REDEFINES CURF-EFFECTIVE-DATE.
               10  CURF-YYYY  PIC 9(4).
               10  CURF-MM    PIC 99.
               10  CURF-DD    PIC 99.
           05  CURF-CANCELLED-FLAG        PIC X.
           05  CURF-FILLER          PIC X(31).
