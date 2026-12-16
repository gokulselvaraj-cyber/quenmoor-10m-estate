<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-surveyor-search: marine surveyor so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Surveyor" />
</jsp:include>
<div class="qnm-page qnm-marine-surveyor">
  <h1>Marine Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Marine ref</th>
      <th>Country code</th>
      <th>Effective date</th>
      <th>Status code</th>
      <th>Cargo class</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineSurveyor.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${marineSurveyor.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSurveyor.statusCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSurveyor.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSurveyor.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
