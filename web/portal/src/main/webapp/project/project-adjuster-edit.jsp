<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-adjuster-edit: project adjuster once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Adjuster" />
</jsp:include>
<div class="qnm-page qnm-project-adjuster">
  <h1>Project Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Project ref</th>
      <th>Port of loading</th>
      <th>Insured name</th>
      <th>Lien flag</th>
      <th>Contact email</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectAdjuster.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAdjuster.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectAdjuster.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-adjuster.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectAdjuster.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-adjuster.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectAdjuster.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-adjuster.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectAdjuster.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-adjuster.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectAdjuster.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-adjuster.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(projectAdjuster.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${projectAdjuster.quantity == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAdjuster.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectAdjuster.surveyorRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAdjuster.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectAdjuster.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-adjuster.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectAdjuster.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${projectAdjuster.containerCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAdjuster.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectAdjuster.contactEmail == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAdjuster.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectAdjuster.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-adjuster.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectAdjuster.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-adjuster.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectAdjuster.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-adjuster.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectAdjuster.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${projectAdjuster.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-adjuster.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${projectAdjuster.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-adjuster.surveyor-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
