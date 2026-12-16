      * ==================================================================
      * COPYBOOK : RATL0404 - BALTIC LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL0404.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(16).
           05  RATL-EXPIRY-DATE           PIC 9(8).
           05  RATL-EXPIRY-DATE-R REDEFINES RATL-EXPIRY-DATE.
               10  RATL-YYYY  PIC 9(4).
               10  RATL-MM    PIC 99.
               10  RATL-DD    PIC 99.
           05  RATL-TREATY-REF            PIC X(12).
           05  RATL-STATUS-CODE           PIC X(3).
           05  RATL-REMARKS               PIC X(120).
           05  RATL-CARGO-CLASS           PIC X(4).
           05  RATL-SURVEYOR-REF          PIC X(12).
           05  RATL-VOYAGE-REF            PIC X(16).
           05  RATL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATL-QUANTITY              PIC S9(9) COMP.
           05  RATL-LINE-COUNT            PIC S9(9) COMP.
           05  RATL-FILLER          PIC X(20).
