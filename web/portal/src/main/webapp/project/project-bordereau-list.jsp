<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-bordereau-list: project bordereau for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Bordereau" />
</jsp:include>
<div class="qnm-page qnm-project-bordereau">
  <h1>Project Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Project ref</th>
      <th>Cancelled flag</th>
      <th>Contact email</th>
      <th>Voyage ref</th>
      <th>Insured name</th>
      <th>Broker ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectBordereau.bordereauNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-bordereau.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBordereau.deductibleAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBordereau.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBordereau.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-bordereau.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-bordereau.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-bordereau.voyage-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
