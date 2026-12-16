<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-voyage-search: marine voyage after the broker amends the slip --%>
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
  <c:if test="${marineVoyage.voyageNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.voyageNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marineVoyage.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${marineVoyage.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(marineVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marineVoyage.updatedTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(marineVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineVoyage.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${marineVoyage.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineVoyage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${marineVoyage.countryCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineVoyage.contactEmail == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineVoyage.cargoClass == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.voyageNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(marineVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <c:if test="${marineVoyage.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.contactEmail == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-voyage.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineVoyage.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-voyage.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.taxAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVoyage.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-voyage.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVoyage.treatyRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineVoyage.taxAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVoyage.taxAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
