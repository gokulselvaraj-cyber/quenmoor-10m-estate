      * ==================================================================
      * COPYBOOK : BORI05A9 - EMEA1INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI05A9.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(10).
           05  BORI-CREATED-BY            PIC X(12).
           05  BORI-EFFECTIVE-DATE        PIC 9(8).
           05  BORI-EFFECTIVE-DATE-R REDEFINES BORI-EFFECTIVE-DATE.
               10  BORI-YYYY  PIC 9(4).
               10  BORI-MM    PIC 99.
               10  BORI-DD    PIC 99.
           05  BORI-UPDATED-TS            PIC X(26).
           05  BORI-CONTACT-EMAIL         PIC X(80).
           05  BORI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORI-STATUS-CODE           PIC X(3).
           05  BORI-SURVEYOR-REF          PIC X(12).
           05  BORI-BROKER-REF            PIC X(14).
           05  BORI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORI-APPROVED-FLAG         PIC X.
           05  BORI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORI-FILLER          PIC X(25).
