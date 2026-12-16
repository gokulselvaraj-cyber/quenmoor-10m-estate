<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-surveyor-detail: marine surveyor once the treaty year rolls over --%>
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
  <c:choose>
    <c:when test="${marineSurveyor.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSurveyor.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSurveyor.surveyorRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(marineSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineSurveyor.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${marineSurveyor.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSurveyor.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineSurveyor.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${marineSurveyor.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-surveyor.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(marineSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <c:if test="${marineSurveyor.surveyorNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineSurveyor.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineSurveyor.surveyorNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(marineSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marineSurveyor.settlementDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSurveyor.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineSurveyor.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${marineSurveyor.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-surveyor.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.surveyorNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSurveyor.voyageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSurveyor.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-surveyor.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineSurveyor.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-surveyor.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineSurveyor.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineSurveyor.statusCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSurveyor.statusCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
