<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-depot-summary: marine depot when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Depot" />
</jsp:include>
<div class="qnm-page qnm-marine-depot">
  <h1>Marine Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Marine ref</th>
      <th>Created by</th>
      <th>Broker ref</th>
      <th>Container count</th>
      <th>Port of loading</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineDepot.depotNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-depot.depot-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineDepot.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-depot.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineDepot.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-depot.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineDepot.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-depot.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDepot.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineDepot.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDepot.containerCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineDepot.createdBy == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDepot.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-depot.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineDepot.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-depot.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineDepot.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-depot.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="depotNo">Depot no</label>
    <input type="text" id="depotNo" name="depotNo" value="${fn:escapeXml(marineDepot.depotNo)}" />
    <span class="hint"><fmt:message key="hint.depot-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineDepot.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineDepot.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-depot.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDepot.createdBy == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineDepot.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDepot.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineDepot.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineDepot.marineRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineDepot.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
