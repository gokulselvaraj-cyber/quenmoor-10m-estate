      * ==================================================================
      * COPYBOOK : STAM04PX - LEVANT MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM04PX.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(12).
           05  STAM-APPROVED-FLAG         PIC X.
           05  STAM-STATUS-CODE           PIC X(3).
           05  STAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAM-EFFECTIVE-DATE        PIC 9(8).
           05  STAM-EFFECTIVE-DATE-R REDEFINES STAM-EFFECTIVE-DATE.
               10  STAM-YYYY  PIC 9(4).
               10  STAM-MM    PIC 99.
               10  STAM-DD    PIC 99.
           05  STAM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAM-COUNTRY-CODE          PIC X(2).
           05  STAM-FILLER          PIC X(37).
