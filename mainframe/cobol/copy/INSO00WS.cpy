      * ==================================================================
      * COPYBOOK : INSO00WS - EMEA OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO00WS.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(12).
           05  INSO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-LINE-COUNT            PIC S9(9) COMP.
           05  INSO-VESSEL-NAME           PIC X(40).
           05  INSO-INSURED-NAME          PIC X(60).
           05  INSO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSO-REMARKS               PIC X(120).
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-SURVEYOR-REF          PIC X(12).
           05  INSO-TREATY-REF            PIC X(12).
           05  INSO-LIEN-FLAG             PIC X.
           05  INSO-VOYAGE-REF            PIC X(16).
           05  INSO-EXPIRY-DATE           PIC 9(8).
           05  INSO-EXPIRY-DATE-R REDEFINES INSO-EXPIRY-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-FILLER          PIC X(20).
