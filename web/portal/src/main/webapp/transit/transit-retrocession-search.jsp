<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-retrocession-search: transit retrocession ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Retrocession" />
</jsp:include>
<div class="qnm-page qnm-transit-retrocession">
  <h1>Transit Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Transit ref</th>
      <th>Surveyor ref</th>
      <th>Expiry date</th>
      <th>Gross amount</th>
      <th>Net amount</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitRetrocession.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitRetrocession.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRetrocession.transitRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRetrocession.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitRetrocession.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${transitRetrocession.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(transitRetrocession.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(transitRetrocession.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitRetrocession.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRetrocession.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitRetrocession.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRetrocession.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(transitRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:if test="${transitRetrocession.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-retrocession.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitRetrocession.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRetrocession.expiryDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRetrocession.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(transitRetrocession.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${transitRetrocession.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitRetrocession.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitRetrocession.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRetrocession.transitRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRetrocession.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitRetrocession.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-retrocession.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRetrocession.currencyCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRetrocession.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitRetrocession.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRetrocession.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRetrocession.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitRetrocession.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitRetrocession.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-retrocession.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRetrocession.currencyCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRetrocession.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitRetrocession.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRetrocession.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(transitRetrocession.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${transitRetrocession.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-retrocession.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitRetrocession.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitRetrocession.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-retrocession.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitRetrocession.retrocessionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitRetrocession.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitRetrocession.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitRetrocession.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-retrocession.gross-weight-kg.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
