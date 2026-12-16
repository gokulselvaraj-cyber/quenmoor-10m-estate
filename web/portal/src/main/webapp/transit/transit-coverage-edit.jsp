<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-coverage-edit: transit coverage when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Coverage" />
</jsp:include>
<div class="qnm-page qnm-transit-coverage">
  <h1>Transit Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Transit ref</th>
      <th>Priority</th>
      <th>Gross weight kg</th>
      <th>Expiry date</th>
      <th>Vessel name</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitCoverage.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-coverage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitCoverage.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-coverage.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitCoverage.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-coverage.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCoverage.vesselName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCoverage.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitCoverage.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${transitCoverage.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-coverage.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
