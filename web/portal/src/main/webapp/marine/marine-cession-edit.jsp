<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-cession-edit: marine cession so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Cession" />
</jsp:include>
<div class="qnm-page qnm-marine-cession">
  <h1>Marine Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Marine ref</th>
      <th>Line count</th>
      <th>Created by</th>
      <th>Container count</th>
      <th>Rate pct</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineCession.marineRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCession.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineCession.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${marineCession.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cession.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.cessionNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cession.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-cession.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marineCession.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${marineCession.cessionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCession.createdBy == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCession.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCession.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCession.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineCession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineCession.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${marineCession.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCession.cessionNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCession.cessionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCession.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-cession.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCession.cessionNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCession.cessionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cessionNo">Cession no</label>
    <input type="text" id="cessionNo" name="cessionNo" value="${fn:escapeXml(marineCession.cessionNo)}" />
    <span class="hint"><fmt:message key="hint.cession-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineCession.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCession.lineCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCession.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCession.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-cession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.cessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cession.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCession.lineCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCession.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineCession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCession.ratePct == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCession.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCession.remarks == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCession.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCession.cessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineCession.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cession.rate-pct.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
