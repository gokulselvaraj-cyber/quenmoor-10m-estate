<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-endorsement-edit: transit endorsement after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Endorsement" />
</jsp:include>
<div class="qnm-page qnm-transit-endorsement">
  <h1>Transit Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Transit ref</th>
      <th>Status code</th>
      <th>Contact email</th>
      <th>Lien flag</th>
      <th>Currency code</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitEndorsement.endorsementNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitEndorsement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitEndorsement.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitEndorsement.statusCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitEndorsement.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${transitEndorsement.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(transitEndorsement.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${transitEndorsement.effectiveDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitEndorsement.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${transitEndorsement.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-endorsement.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(transitEndorsement.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${transitEndorsement.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitEndorsement.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(transitEndorsement.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${transitEndorsement.statusCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitEndorsement.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitEndorsement.endorsementNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.endorsementNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitEndorsement.transitRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitEndorsement.endorsementNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitEndorsement.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
