<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-voyage-detail: marine voyage for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Voyage" />
</jsp:include>
<div class="qnm-page qnm-marine-voyage">
  <h1>Marine Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Marine ref</th>
      <th>Line count</th>
      <th>Country code</th>
      <th>Priority</th>
      <th>Cargo class</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineVoyage.lineCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineVoyage.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineVoyage.containerCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(marineVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineVoyage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${marineVoyage.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineVoyage.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineVoyage.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineVoyage.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.voyageNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.voyageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineVoyage.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineVoyage.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.priority == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marineVoyage.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marineVoyage.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${marineVoyage.voyageNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineVoyage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${marineVoyage.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineVoyage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${marineVoyage.updatedTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.updatedTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
