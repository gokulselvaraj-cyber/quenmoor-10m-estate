<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-endorsement-search: inland endorsement for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Endorsement" />
</jsp:include>
<div class="qnm-page qnm-inland-endorsement">
  <h1>Inland Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Inland ref</th>
      <th>Created ts</th>
      <th>Net amount</th>
      <th>Lien flag</th>
      <th>Expiry date</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandEndorsement.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandEndorsement.endorsementNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandEndorsement.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-endorsement.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandEndorsement.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandEndorsement.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-endorsement.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandEndorsement.endorsementNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandEndorsement.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-endorsement.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandEndorsement.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandEndorsement.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandEndorsement.expiryDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandEndorsement.expiryDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandEndorsement.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${inlandEndorsement.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-endorsement.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandEndorsement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandEndorsement.ratePct == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandEndorsement.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-endorsement.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandEndorsement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandEndorsement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${inlandEndorsement.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-endorsement.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandEndorsement.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandEndorsement.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandEndorsement.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandEndorsement.endorsementNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandEndorsement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${inlandEndorsement.endorsementNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandEndorsement.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandEndorsement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${inlandEndorsement.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-endorsement.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandEndorsement.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-endorsement.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandEndorsement.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${inlandEndorsement.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-endorsement.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandEndorsement.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-endorsement.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandEndorsement.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
