<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-excess-summary: project excess so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Excess" />
</jsp:include>
<div class="qnm-page qnm-project-excess">
  <h1>Project Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Project ref</th>
      <th>Rate pct</th>
      <th>Approved flag</th>
      <th>Container count</th>
      <th>Reserve amount</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectExcess.insuredName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExcess.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExcess.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectExcess.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExcess.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-excess.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExcess.statusCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExcess.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-excess.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectExcess.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-excess.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectExcess.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${projectExcess.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectExcess.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-excess.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(projectExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectExcess.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(projectExcess.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${projectExcess.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-excess.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(projectExcess.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${projectExcess.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectExcess.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-excess.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(projectExcess.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${projectExcess.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectExcess.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-excess.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExcess.settlementDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExcess.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-excess.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectExcess.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExcess.excessNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.excessNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExcess.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExcess.approvedFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExcess.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectExcess.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${projectExcess.ratePct == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(projectExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectExcess.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
