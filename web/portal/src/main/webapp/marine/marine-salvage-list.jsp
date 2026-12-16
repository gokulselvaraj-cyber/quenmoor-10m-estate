<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-salvage-list: marine salvage before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Salvage" />
</jsp:include>
<div class="qnm-page qnm-marine-salvage">
  <h1>Marine Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Marine ref</th>
      <th>Status code</th>
      <th>Created by</th>
      <th>Line count</th>
      <th>Voyage ref</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineSalvage.treatyRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSalvage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSalvage.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-salvage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineSalvage.salvageNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineSalvage.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineSalvage.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${marineSalvage.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-salvage.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineSalvage.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-salvage.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineSalvage.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineSalvage.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineSalvage.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineSalvage.salvageNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSalvage.salvageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSalvage.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-salvage.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="salvageNo">Salvage no</label>
    <input type="text" id="salvageNo" name="salvageNo" value="${fn:escapeXml(marineSalvage.salvageNo)}" />
    <span class="hint"><fmt:message key="hint.salvage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineSalvage.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineSalvage.contactEmail == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSalvage.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSalvage.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-salvage.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineSalvage.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-salvage.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineSalvage.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineSalvage.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSalvage.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSalvage.treatyRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSalvage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSalvage.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSalvage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSalvage.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSalvage.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineSalvage.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineSalvage.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${marineSalvage.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-salvage.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineSalvage.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-salvage.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineSalvage.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-salvage.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineSalvage.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-salvage.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(marineSalvage.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineSalvage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
