<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-journal-edit: hull journal once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Journal" />
</jsp:include>
<div class="qnm-page qnm-hull-journal">
  <h1>Hull Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Hull ref</th>
      <th>Treaty ref</th>
      <th>Sum insured</th>
      <th>Reserve amount</th>
      <th>Created by</th>
      <th>Broker ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${hullJournal.taxAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullJournal.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullJournal.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-journal.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullJournal.cargoClass == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullJournal.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullJournal.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullJournal.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${hullJournal.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-journal.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullJournal.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${hullJournal.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-journal.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullJournal.taxAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullJournal.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullJournal.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullJournal.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-journal.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullJournal.createdBy == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullJournal.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullJournal.sumInsured == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullJournal.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullJournal.treatyRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullJournal.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="journalNo">Journal no</label>
    <input type="text" id="journalNo" name="journalNo" value="${fn:escapeXml(hullJournal.journalNo)}" />
    <span class="hint"><fmt:message key="hint.journal-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullJournal.cargoClass == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullJournal.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullJournal.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-journal.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullJournal.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${hullJournal.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-journal.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullJournal.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-journal.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullJournal.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-journal.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullJournal.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-journal.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullJournal.cargoClass == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullJournal.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullJournal.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullJournal.sumInsured == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullJournal.sumInsured}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
