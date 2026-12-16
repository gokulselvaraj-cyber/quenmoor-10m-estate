      * ==================================================================
      * COPYBOOK : SLIH05ET - EMEA1HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH05ET.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(12).
           05  SLIH-PERIL-CODE            PIC X(4).
           05  SLIH-STATUS-CODE           PIC X(3).
           05  SLIH-SETTLEMENT-DATE       PIC 9(8).
           05  SLIH-SETTLEMENT-DATE-R REDEFINES SLIH-SETTLEMENT-DATE.
               10  SLIH-YYYY  PIC 9(4).
               10  SLIH-MM    PIC 99.
               10  SLIH-DD    PIC 99.
           05  SLIH-VESSEL-NAME           PIC X(40).
           05  SLIH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIH-APPROVED-FLAG         PIC X.
           05  SLIH-CONTACT-EMAIL         PIC X(80).
           05  SLIH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIH-FILLER          PIC X(21).
