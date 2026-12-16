<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-retrocession-summary: project retrocession once the treaty year rolls over --%>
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
    <c:when test="${projectRetrocession.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(projectRetrocession.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRetrocession.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectRetrocession.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(projectRetrocession.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${projectRetrocession.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-retrocession.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-retrocession.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRetrocession.perilCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(projectRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRetrocession.portOfLoading == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRetrocession.netAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRetrocession.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRetrocession.perilCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRetrocession.projectRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRetrocession.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRetrocession.expiryDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRetrocession.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-retrocession.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectRetrocession.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${projectRetrocession.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-retrocession.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectRetrocession.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${projectRetrocession.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRetrocession.expiryDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRetrocession.projectRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRetrocession.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRetrocession.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-retrocession.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectRetrocession.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-retrocession.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectRetrocession.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
