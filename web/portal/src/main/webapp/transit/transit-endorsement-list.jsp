<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-endorsement-list: transit endorsement after the broker amends the slip --%>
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
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitEndorsement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${transitEndorsement.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitEndorsement.endorsementNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitEndorsement.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitEndorsement.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-endorsement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitEndorsement.voyageRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitEndorsement.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitEndorsement.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitEndorsement.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitEndorsement.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(transitEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <c:if test="${transitEndorsement.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitEndorsement.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitEndorsement.currencyCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitEndorsement.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitEndorsement.quantity == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitEndorsement.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitEndorsement.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-endorsement.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitEndorsement.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(transitEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(transitEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitEndorsement.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${transitEndorsement.currencyCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitEndorsement.endorsementNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.endorsementNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitEndorsement.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${transitEndorsement.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitEndorsement.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitEndorsement.expiryDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitEndorsement.effectiveDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(transitEndorsement.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${transitEndorsement.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-endorsement.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitEndorsement.taxAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitEndorsement.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitEndorsement.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-endorsement.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(transitEndorsement.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
