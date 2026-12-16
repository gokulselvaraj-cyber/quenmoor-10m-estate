      * ==================================================================
      * COPYBOOK : CLAM065P - AMER1MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM065P.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(10).
           05  CLAM-LINE-COUNT            PIC S9(9) COMP.
           05  CLAM-QUANTITY              PIC S9(9) COMP.
           05  CLAM-COUNTRY-CODE          PIC X(2).
           05  CLAM-SURVEYOR-REF          PIC X(12).
           05  CLAM-VOYAGE-REF            PIC X(16).
           05  CLAM-STATUS-CODE           PIC X(3).
           05  CLAM-CONTACT-EMAIL         PIC X(80).
           05  CLAM-REMARKS               PIC X(120).
           05  CLAM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAM-PERIL-CODE            PIC X(4).
           05  CLAM-FILLER          PIC X(29).
