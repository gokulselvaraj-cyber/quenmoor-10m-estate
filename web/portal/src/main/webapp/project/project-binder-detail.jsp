<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-binder-detail: project binder for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Binder" />
</jsp:include>
<div class="qnm-page qnm-project-binder">
  <h1>Project Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Project ref</th>
      <th>Insured name</th>
      <th>Effective date</th>
      <th>Vessel name</th>
      <th>Voyage ref</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectBinder.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-binder.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBinder.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectBinder.binderNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectBinder.surveyorRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectBinder.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${projectBinder.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-binder.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.binderNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-binder.binder-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectBinder.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${projectBinder.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-binder.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-binder.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-binder.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-binder.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBinder.binderNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(projectBinder.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${projectBinder.projectRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBinder.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-binder.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectBinder.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${projectBinder.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-binder.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectBinder.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectBinder.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-binder.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectBinder.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(projectBinder.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(projectBinder.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${projectBinder.insuredName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectBinder.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(projectBinder.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectBinder.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${projectBinder.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-binder.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-binder.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(projectBinder.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(projectBinder.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(projectBinder.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(projectBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectBinder.projectRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectBinder.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${projectBinder.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-binder.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectBinder.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${projectBinder.binderNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBinder.cargoClass == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.cargoClass}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
