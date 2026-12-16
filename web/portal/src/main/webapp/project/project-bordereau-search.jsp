<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-bordereau-search: project bordereau when the surveyor report arrives --%>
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
  <c:if test="${projectBordereau.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBordereau.bordereauNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBordereau.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.bordereauNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(projectBordereau.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${projectBordereau.bordereauNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBordereau.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBordereau.projectRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBordereau.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBordereau.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-bordereau.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(projectBordereau.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${projectBordereau.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBordereau.projectRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBordereau.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBordereau.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-bordereau.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBordereau.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBordereau.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBordereau.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-bordereau.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-bordereau.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-bordereau.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectBordereau.insuredName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectBordereau.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectBordereau.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-bordereau.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-bordereau.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${projectBordereau.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-bordereau.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
