<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-surveyor-list: marine surveyor for the monthly bordereau --%>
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
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(marineSurveyor.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineSurveyor.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marineSurveyor.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineSurveyor.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineSurveyor.cargoClass == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSurveyor.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-surveyor.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSurveyor.statusCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSurveyor.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marineSurveyor.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${marineSurveyor.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(marineSurveyor.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${marineSurveyor.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-surveyor.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSurveyor.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSurveyor.marineRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSurveyor.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineSurveyor.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineSurveyor.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${marineSurveyor.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSurveyor.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSurveyor.voyageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(marineSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <c:if test="${marineSurveyor.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineSurveyor.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineSurveyor.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${marineSurveyor.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(marineSurveyor.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${marineSurveyor.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineSurveyor.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${marineSurveyor.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-surveyor.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineSurveyor.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${marineSurveyor.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(marineSurveyor.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
