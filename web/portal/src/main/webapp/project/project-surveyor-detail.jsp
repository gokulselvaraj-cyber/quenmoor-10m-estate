<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-surveyor-detail: project surveyor when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Surveyor" />
</jsp:include>
<div class="qnm-page qnm-project-surveyor">
  <h1>Project Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Project ref</th>
      <th>Reserve amount</th>
      <th>Expiry date</th>
      <th>Insured name</th>
      <th>Quantity</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectSurveyor.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-surveyor.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(projectSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSurveyor.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSurveyor.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectSurveyor.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectSurveyor.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-surveyor.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(projectSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <c:if test="${projectSurveyor.surveyorNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-surveyor.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSurveyor.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSurveyor.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectSurveyor.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSurveyor.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSurveyor.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(projectSurveyor.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectSurveyor.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${projectSurveyor.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-surveyor.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-surveyor.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
