<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-carrier-list: transit carrier before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Carrier" />
</jsp:include>
<div class="qnm-page qnm-transit-carrier">
  <h1>Transit Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Transit ref</th>
      <th>Status code</th>
      <th>Contact email</th>
      <th>Priority</th>
      <th>Created ts</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitCarrier.carrierNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitCarrier.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-carrier.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitCarrier.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitCarrier.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${transitCarrier.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-carrier.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitCarrier.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-carrier.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitCarrier.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${transitCarrier.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-carrier.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitCarrier.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-carrier.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitCarrier.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-carrier.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitCarrier.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${transitCarrier.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-carrier.rate-pct.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
