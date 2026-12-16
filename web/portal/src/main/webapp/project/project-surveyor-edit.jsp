<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-surveyor-edit: project surveyor for the monthly bordereau --%>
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
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(projectSurveyor.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectSurveyor.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectSurveyor.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSurveyor.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSurveyor.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectSurveyor.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectSurveyor.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-surveyor.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(projectSurveyor.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSurveyor.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSurveyor.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSurveyor.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(projectSurveyor.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSurveyor.reserveAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSurveyor.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSurveyor.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-surveyor.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-surveyor.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(projectSurveyor.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectSurveyor.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSurveyor.quantity == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSurveyor.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSurveyor.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSurveyor.quantity == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSurveyor.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(projectSurveyor.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${projectSurveyor.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(projectSurveyor.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${projectSurveyor.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-surveyor.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectSurveyor.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${projectSurveyor.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-surveyor.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-surveyor.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-surveyor.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.surveyorNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSurveyor.quantity == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSurveyor.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSurveyor.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-surveyor.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectSurveyor.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-surveyor.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSurveyor.projectRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSurveyor.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectSurveyor.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(projectSurveyor.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectSurveyor.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
