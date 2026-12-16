<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-endorsement-list: emea offshore endorsement for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Endorsement" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-endorsement">
  <h1>Emea Offshore Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Offshore ref</th>
      <th>Status code</th>
      <th>Currency code</th>
      <th>Effective date</th>
      <th>Port of discharge</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(emeaOffshoreEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <c:if test="${emeaOffshoreEndorsement.endorsementNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaOffshoreEndorsement.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaOffshoreEndorsement.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreEndorsement.settlementDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreEndorsement.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreEndorsement.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-endorsement.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaOffshoreEndorsement.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${emeaOffshoreEndorsement.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-endorsement.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreEndorsement.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-endorsement.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreEndorsement.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-endorsement.offshore-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreEndorsement.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreEndorsement.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreEndorsement.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-endorsement.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreEndorsement.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreEndorsement.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreEndorsement.endorsementNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreEndorsement.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreEndorsement.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreEndorsement.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-endorsement.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreEndorsement.perilCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreEndorsement.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreEndorsement.perilCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreEndorsement.perilCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
