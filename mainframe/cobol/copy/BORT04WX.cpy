      * ==================================================================
      * COPYBOOK : BORT04WX - LEVANT TRANSIT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORT04WX.
           05  BORT-REC-TYPE        PIC X(2).
           05  BORT-BORDEREAU-NO          PIC X(12).
           05  BORT-TRANSIT-REF           PIC X(10).
           05  BORT-STATUS-CODE           PIC X(3).
           05  BORT-LINE-COUNT            PIC S9(9) COMP.
           05  BORT-VOYAGE-REF            PIC X(16).
           05  BORT-QUANTITY              PIC S9(9) COMP.
           05  BORT-REMARKS               PIC X(120).
           05  BORT-SURVEYOR-REF          PIC X(12).
           05  BORT-PORT-OF-LOADING       PIC X(5).
           05  BORT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORT-FILLER          PIC X(25).
