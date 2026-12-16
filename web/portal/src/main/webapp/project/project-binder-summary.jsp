<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-binder-summary: project binder when the surveyor report arrives --%>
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
  <c:choose>
    <c:when test="${projectBinder.voyageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBinder.binderNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-binder.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-binder.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBinder.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBinder.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-binder.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-binder.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-binder.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-binder.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.binderNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-binder.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBinder.createdTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(projectBinder.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${projectBinder.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBinder.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-binder.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-binder.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-binder.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-binder.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectBinder.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-binder.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBinder.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBinder.vesselName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
