      * ==================================================================
      * COPYBOOK : VESH04GD - LEVANT HULL VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESH04GD.
           05  VESH-REC-TYPE        PIC X(2).
           05  VESH-VESSEL-NO             PIC X(12).
           05  VESH-HULL-REF              PIC X(10).
           05  VESH-REMARKS               PIC X(120).
           05  VESH-CREATED-BY            PIC X(12).
           05  VESH-PORT-OF-LOADING       PIC X(5).
           05  VESH-UPDATED-TS            PIC X(26).
           05  VESH-VOYAGE-REF            PIC X(16).
           05  VESH-VESSEL-NAME           PIC X(40).
           05  VESH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESH-LIEN-FLAG             PIC X.
           05  VESH-FILLER          PIC X(29).
