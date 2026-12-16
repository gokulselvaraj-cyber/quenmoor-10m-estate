<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-retrocession-search: project retrocession ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Retrocession" />
</jsp:include>
<div class="qnm-page qnm-project-retrocession">
  <h1>Project Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Project ref</th>
      <th>Peril code</th>
      <th>Rate pct</th>
      <th>Cancelled flag</th>
      <th>Expiry date</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectRetrocession.portOfLoading == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRetrocession.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRetrocession.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(projectRetrocession.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(projectRetrocession.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${projectRetrocession.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRetrocession.settlementDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRetrocession.netAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRetrocession.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.priority.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-retrocession.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRetrocession.portOfLoading == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRetrocession.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRetrocession.ratePct == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRetrocession.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-retrocession.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRetrocession.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRetrocession.portOfLoading == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRetrocession.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-retrocession.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-retrocession.priority.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-retrocession.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(projectRetrocession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${projectRetrocession.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRetrocession.settlementDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRetrocession.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-retrocession.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
